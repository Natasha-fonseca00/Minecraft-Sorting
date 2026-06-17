import type { HoverState } from "@/lib/types";

const RARITY: Record<string, { color: string; label: string }> = {
  common:   { color: "#ffffff", label: "Comum" },
  uncommon: { color: "#7bff7b", label: "Incomum" },
  rare:     { color: "#55ffff", label: "Raro" },
  epic:     { color: "#f06bff", label: "Épico" },
};

function fmtFull(v: number): string {
  return Number.isInteger(v)
    ? v.toLocaleString("pt-BR")
    : v.toLocaleString("pt-BR", { minimumFractionDigits: 1, maximumFractionDigits: 1 });
}

export default function ItemTooltip({ hover }: { hover: HoverState | null }) {
  if (!hover) return null;
  const { item, x, y } = hover;
  const r = RARITY[item.rarity?.toLowerCase()] ?? RARITY.common;

  const W = 220, H = 130;
  let left = x + 18, top = y + 16;
  if (left + W > window.innerWidth)  left = x - W - 14;
  if (top  + H > window.innerHeight) top  = window.innerHeight - H - 8;
  if (top < 8) top = 8;

  return (
    <div className="tooltip" style={{ left, top }}>
      <div className="tt-name" style={{ color: r.color }}>{item.name}</div>
      <div className="tt-sub">
        {item.type} · <span style={{ color: r.color }}>{r.label}</span>
      </div>
      <div className="tt-gap" />
      <div className="tt-stat">
        <span className="tt-k">Poder</span>
        <span className="tt-v power">{fmtFull(item.attack)}</span>
      </div>
      <div className="tt-stat">
        <span className="tt-k">Valor</span>
        <span className="tt-v price">{fmtFull(item.price)}</span>
      </div>
    </div>
  );
}
