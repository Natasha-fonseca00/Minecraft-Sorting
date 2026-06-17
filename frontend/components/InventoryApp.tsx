"use client";

import { useState, useMemo, useEffect, useRef, useCallback } from "react";
import type { Item, SortKey, SortDir, ItemWithIcon, HoverState } from "@/lib/types";
import { fetchItems } from "@/lib/api";
import FilterBar from "./FilterBar";
import InventoryGrid from "./InventoryGrid";
import ItemTooltip from "./ItemTooltip";

function hashStr(s: string): number {
  let h = 2166136261 >>> 0;
  for (let i = 0; i < s.length; i++) {
    h ^= s.charCodeAt(i);
    h = Math.imul(h, 16777619);
  }
  return h >>> 0;
}

const ICON_PAL: Record<string, string[]> = {
  common:   ["#c2c2cc", "#9a9aa6", "#dedee6"],
  uncommon: ["#6fcf6f", "#3f9e3f", "#a6e8a6"],
  rare:     ["#5aa9ff", "#357fe0", "#a6cfff"],
  epic:     ["#c06bff", "#9333d6", "#e3b3ff"],
};

function makeIcon(item: Item): string {
  const N = 16;
  const cv = document.createElement("canvas");
  cv.width = N; cv.height = N;
  const ctx = cv.getContext("2d")!;
  const pal = ICON_PAL[item.rarity] || ICON_PAL.common;
  let s = (Math.imul(item.id || 1, 2654435761) ^ hashStr(item.name || "")) >>> 0;
  const rnd = () => { s = (Math.imul(s, 1664525) + 1013904223) >>> 0; return s / 4294967296; };

  const grid: (string | null)[][] = Array.from({ length: N }, () => new Array(N).fill(null));
  for (let y = 3; y < 13; y++) {
    for (let x = 3; x < 8; x++) {
      if (rnd() < 0.58) {
        const col = pal[Math.floor(rnd() * pal.length)];
        grid[y][x] = col;
        grid[y][N - 1 - x] = col;
      }
    }
  }
  const out = "#16161c";
  const filled = (x: number, y: number) =>
    x >= 0 && y >= 0 && x < N && y < N && !!grid[y][x] && grid[y][x] !== out;
  for (let y = 0; y < N; y++)
    for (let x = 0; x < N; x++)
      if (!grid[y][x] && (filled(x-1,y) || filled(x+1,y) || filled(x,y-1) || filled(x,y+1)))
        grid[y][x] = out;
  for (let y = 0; y < N; y++)
    for (let x = 0; x < N; x++)
      if (grid[y][x]) { ctx.fillStyle = grid[y][x]!; ctx.fillRect(x, y, 1, 1); }
  return cv.toDataURL();
}

export default function InventoryApp({ initialItems }: { initialItems: Item[] }) {
  const [items, setItems] = useState<Item[]>(initialItems);
  const [sort, setSort] = useState<{ key: SortKey; dir: SortDir }>({ key: "name", dir: "asc" });
  const [query, setQuery] = useState("");
  const [hover, setHover] = useState<HoverState | null>(null);
  const [iconMap, setIconMap] = useState<Record<number, string>>({});
  const scalerRef = useRef<HTMLDivElement>(null);

  // Gera ícones pixel-art placeholder apenas no cliente
  useEffect(() => {
    const map: Record<number, string> = {};
    for (const item of initialItems)
      if (!item.image_url) map[item.id] = makeIcon(item);
    setIconMap(map);
  }, [initialItems]);

  // Textura de ruído no fundo
  useEffect(() => {
    const N = 16;
    const cv = document.createElement("canvas");
    cv.width = N; cv.height = N;
    const ctx = cv.getContext("2d")!;
    const base = [29, 29, 34];
    for (let i = 0; i < N; i++)
      for (let j = 0; j < N; j++) {
        const d = (Math.random() * 16 - 6) | 0;
        ctx.fillStyle = `rgb(${base[0]+d},${base[1]+d},${base[2]+d})`;
        ctx.fillRect(i, j, 1, 1);
      }
    document.body.style.backgroundImage = `url(${cv.toDataURL()})`;
    document.body.style.backgroundSize = "64px 64px";
    document.body.style.backgroundRepeat = "repeat";
  }, []);

  const itemsWithIcon = useMemo((): ItemWithIcon[] =>
    items.map(it => ({
      ...it,
      _icon: it.image_url ? null : (iconMap[it.id] ?? null),
    })),
    [items, iconMap]
  );

  const visible = useMemo(() => {
    const q = query.trim().toLowerCase();
    if (!q) return itemsWithIcon;
    const strip = (s: string) => s.toLowerCase().normalize("NFD").replace(/[̀-ͯ]/g, "");
    const qq = strip(q);
    return itemsWithIcon.filter(it => strip(it.name).includes(qq));
  }, [itemsWithIcon, query]);

  const onSort = useCallback(async (key: SortKey) => {
    const newDir: SortDir = sort.key === key
      ? (sort.dir === "asc" ? "desc" : "asc")
      : (key === "name" ? "asc" : "desc");

    setSort({ key, dir: newDir });

    try {
      const fetched = await fetchItems({ sort_by: key, order: newDir });
      setItems(fetched);
    } catch {
      // backend offline: mantém os itens atuais
    }
  }, [sort]);

  const onHover = useCallback((item: Item | null, e?: React.MouseEvent) => {
    if (!item || !e) { setHover(null); return; }
    setHover({ item, x: e.clientX, y: e.clientY });
  }, []);

  // Escala responsiva (fit-to-viewport)
  useEffect(() => {
    const el = scalerRef.current;
    if (!el) return;
    const fit = () => {
      el.style.transform = "scale(1)";
      const r = el.getBoundingClientRect();
      const sc = Math.min(1, (window.innerWidth - 24) / r.width, (window.innerHeight - 24) / r.height);
      el.style.transform = `scale(${sc})`;
    };
    fit();
    window.addEventListener("resize", fit);
    return () => window.removeEventListener("resize", fit);
  }, [visible.length]);

  return (
    <div className="stage">
      <div className="scaler" ref={scalerRef}>
        <FilterBar sort={sort} onSort={onSort} query={query} onQuery={setQuery} />
        <InventoryGrid items={visible} onHover={onHover} />
      </div>
      <ItemTooltip hover={hover} />
    </div>
  );
}
