export interface Item {
  id: number;
  name: string;
  type: string;
  rarity: "common" | "uncommon" | "rare" | "epic";
  attack: number;
  price: number;
  image_url: string;
}

export type SortKey = "name" | "attack" | "price";
export type SortDir = "asc" | "desc";

export interface ItemWithIcon extends Item {
  _icon: string | null;
}

export interface HoverState {
  item: Item;
  x: number;
  y: number;
}
