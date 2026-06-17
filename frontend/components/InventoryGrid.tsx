import type { ItemWithIcon, Item } from "@/lib/types";
import ItemSlot from "./ItemSlot";

interface Props {
  items: ItemWithIcon[];
  onHover: (item: Item | null, e?: React.MouseEvent) => void;
}

export default function InventoryGrid({ items, onHover }: Props) {
  const main: (ItemWithIcon | null)[] = [];
  for (let i = 0; i < 33; i++) main.push(items[i] ?? null);
  const hot: (ItemWithIcon | null)[] = [];
  for (let i = 0; i < 11; i++) hot.push(items[33 + i] ?? null);

  return (
    <div className="gui">
      <div className="grid main">
        {main.map((it, i) => <ItemSlot key={i} item={it} onHover={onHover} />)}
      </div>
      <div className="grid hotbar">
        {hot.map((it, i) => <ItemSlot key={i} item={it} onHover={onHover} />)}
      </div>
    </div>
  );
}
