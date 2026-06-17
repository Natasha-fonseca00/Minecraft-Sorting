import { Item } from "./types";

const BASE = process.env.API_URL ?? "http://localhost:8080";

export async function fetchItems(params: {
  sort_by?: string;
  order?: string;
}): Promise<Item[]> {
  const url = new URL("/api/items", BASE);
  if (params.sort_by) url.searchParams.set("sort_by", params.sort_by);
  if (params.order) url.searchParams.set("order", params.order);
  const res = await fetch(url.toString(), { cache: "no-store" });
  if (!res.ok) throw new Error(`Backend error: ${res.status}`);
  return res.json();
}
