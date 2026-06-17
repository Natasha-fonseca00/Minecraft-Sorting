"use client";

import type { SortKey, SortDir } from "@/lib/types";

interface Props {
  sort: { key: SortKey; dir: SortDir };
  onSort: (key: SortKey) => void;
  query: string;
  onQuery: (q: string) => void;
}

export default function FilterBar({ sort, onSort, query, onQuery }: Props) {
  const btn = (key: SortKey, label: string) => {
    const active = sort.key === key;
    let arrow = "";
    if (active) {
      if (key === "name") arrow = sort.dir === "asc" ? "A→Z" : "Z→A";
      else arrow = sort.dir === "asc" ? "▲" : "▼";
    }
    return (
      <button
        key={key}
        className={`mc-btn${active ? " active" : ""}`}
        onClick={() => onSort(key)}
      >
        <span className="lbl">{label}</span>
        <span className="arrow">{arrow}</span>
      </button>
    );
  };

  return (
    <div className="filterbar">
      <span className="fb-label">Ordenar por</span>
      {btn("name", "Nome")}
      {btn("attack", "Poder")}
      {btn("price", "Valor")}
      <div className="mc-search">
        <input
          type="text"
          value={query}
          onChange={e => onQuery(e.target.value)}
          placeholder="Buscar item..."
          spellCheck={false}
        />
        {query && (
          <button className="mc-clear" onClick={() => onQuery("")}>×</button>
        )}
      </div>
    </div>
  );
}
