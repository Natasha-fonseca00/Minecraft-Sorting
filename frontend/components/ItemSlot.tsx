import type { ItemWithIcon, Item } from "@/lib/types";

function fmtCompact(v: number): string {
  if (v >= 1_000_000)
    return (v / 1_000_000).toFixed(1).replace(/\.0$/, "") + "M";
  if (v >= 1_000) return (v / 1_000).toFixed(1).replace(/\.0$/, "") + "k";
  return String(Math.round(v));
}

interface Props {
  item: ItemWithIcon | null;
  onHover: (item: Item | null, e?: React.MouseEvent) => void;
}

export default function ItemSlot({ item, onHover }: Props) {
  if (!item) return <div className="slot empty" />;
  const src = item.image_url || item._icon || "";
  return (
    <div
      className="slot"
      onMouseEnter={(e) => onHover(item, e)}
      onMouseMove={(e) => onHover(item, e)}
      onMouseLeave={() => onHover(null)}
    >
      {src && (
        <>
          <img className="icon" src={src} alt="" draggable={false} />
          <span className="price-tag">
            <span className="count">{fmtCompact(item.price)}</span>
            <img
              className="coin"
              src="https://minecraft.wiki/images/Ore_UI_-_%22Icon_Minecoin%22.png"
              alt=""
              draggable={false}
            />
          </span>
        </>
      )}
    </div>
  );
}
