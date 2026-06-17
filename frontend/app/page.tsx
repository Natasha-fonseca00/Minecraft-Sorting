import { fetchItems } from "@/lib/api";
import type { Item } from "@/lib/types";
import InventoryApp from "@/components/InventoryApp";

export default async function Page() {
  let items: Item[] = [];
  try {
    items = await fetchItems({});
  } catch {
    // backend offline — InventoryApp mostra grid vazio
  }
  return <InventoryApp initialItems={items} />;
}
