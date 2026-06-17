# Frontend — Next.js 15 + Bun

Interface de inventário estilo Minecraft para navegar, filtrar e ordenar os itens da loja.

## Stack

- Next.js 15 com App Router
- React 19
- TypeScript
- Bun como runtime e package manager
- CSS Modules para estilização (sem Tailwind neste projeto — pixel art precisa de controle fino)

## Tipo base — `Item`

```typescript
// lib/types.ts
export interface Item {
  id: number;
  name: string;
  type: string;       // "sword" | "bow" | "axe" | "pickaxe" | "shield" | "trident" | "crossbow"
  rarity: string;     // "common" | "uncommon" | "rare" | "epic"
  attack: number;
  price: number;
  image_url: string;  // URL direta para a imagem na minecraft.wiki
}
```

## Fetch — `lib/api.ts`

```typescript
const BASE_URL = "http://localhost:8080";

export async function fetchItems(params: {
  price_max?: number;
  sort_by?: "attack" | "price";
  order?: "asc" | "desc";
}): Promise<Item[]> {
  const url = new URL(`${BASE_URL}/api/items`);
  if (params.price_max) url.searchParams.set("price_max", String(params.price_max));
  if (params.sort_by)   url.searchParams.set("sort_by", params.sort_by);
  if (params.order)     url.searchParams.set("order", params.order);

  const res = await fetch(url.toString(), { cache: "no-store" });
  if (!res.ok) throw new Error("Falha ao buscar itens");
  return res.json();
}
```

## Fluxo de dados

```
URL (searchParams)
      ↓
app/page.tsx  ← Server Component — lê params, chama fetchItems(), passa pro grid
      ↓
InventoryGrid ← recebe Item[], renderiza slots
      ↓
ItemSlot      ← slot individual com imagem + preço + hover
      ↓
ItemTooltip   ← aparece no hover: name, type, rarity, attack, price
```

Filter e sort mudam a URL via `router.push()` nos Client Components.
O Server Component re-executa, faz novo fetch pro backend C com os params atualizados.

## Componentes

### `app/page.tsx` — Server Component

```tsx
// Lê searchParams, chama fetchItems, passa dados para InventoryGrid
// Também renderiza FilterBar e SortControls acima do grid
```

### `components/InventoryGrid.tsx`

- Grid fixo de **9 colunas × 5 linhas = 45 slots** (igual ao inventário do MC).
- Recebe `items: Item[]` (máx. 10 neste projeto).
- Os primeiros N slots exibem itens reais; o restante exibe slots vazios.
- Fundo escuro estilo MC com borda em bisel (inset box-shadow).

```tsx
interface InventoryGridProps {
  items: Item[];
}
```

### `components/ItemSlot.tsx`

- Quadrado de **64×64px** com fundo cinza-escuro e borda em bisel estilo MC.
- Se tiver item:
  - Exibe `<img>` com a `image_url` do item (pixel-art, `image-rendering: pixelated`).
  - No canto inferior direito: **preço** formatado como `§ 320` (símbolo § no lugar da quantidade).
  - Cor do preço: branco com sombra preta (idêntico ao contador de stack do MC).
- Se estiver vazio: slot escuro sem conteúdo.
- No hover: aciona `ItemTooltip`.

```tsx
interface ItemSlotProps {
  item?: Item;
}
```

### `components/ItemTooltip.tsx`

- Aparece no `onMouseEnter` / `onMouseLeave` do slot.
- Posicionado absolutamente próximo ao slot (cuidado com overflow nas bordas).
- Estilo: fundo roxo-escuro com borda roxa (idêntico ao tooltip de item do MC).
- Conteúdo:
  ```
  Diamond Sword          ← nome, cor branca
  ─────────────────
  Tipo: Sword
  Raridade: Rare         ← cor da raridade: cinza/verde/azul/roxo
  Ataque: 7.0
  Preço: § 320.0
  ```
- **Raridade → cor do nome do item:**
  - `common` → branco (`#FFFFFF`)
  - `uncommon` → verde (`#55FF55`)
  - `rare` → azul (`#5555FF`)
  - `epic` → roxo (`#FF55FF`)

### `components/FilterBar.tsx` — `"use client"`

- Input numérico para `price_max` com label "Preço máximo (moedas)".
- Botão "Filtrar" — ao clicar, chama `router.push()` com o novo searchParam.
- Botão "Limpar" — remove o param `price_max` da URL.
- Estilo: barra acima do inventário, fundo escuro, inputs com borda estilo MC.

### `components/SortControls.tsx` — `"use client"`

- Dois botões de toggle: **"Ordenar por Ataque"** e **"Ordenar por Preço"**.
- Ao clicar no mesmo botão duas vezes, alterna entre `asc` e `desc`.
- Ícone de seta (▲ / ▼) indica a direção atual.
- Estado ativo visualmente destacado (borda branca ou fundo mais claro).
- Atualiza a URL via `router.push()`.

## Estilo — identidade visual Minecraft

Seguir fielmente as cores do jogo:

```css
/* Referência de cores */
--mc-slot-bg:        #8B8B8B;   /* fundo do slot */
--mc-slot-border-lt: #FFFFFF;   /* borda clara (topo/esquerda) */
--mc-slot-border-dk: #373737;   /* borda escura (baixo/direita) */
--mc-inventory-bg:   #C6C6C6;   /* fundo do painel inventário */
--mc-tooltip-bg:     #100010;   /* fundo do tooltip */
--mc-tooltip-border: #5000A0;   /* borda do tooltip */
--mc-text-white:     #FFFFFF;
--mc-text-shadow:    #3F3F3F;   /* sombra do texto */
```

A font do texto do inventário deve ser **"Minecraft" (pixel font)** ou fallback `monospace`.
Disponível via: `https://fonts.cdnfonts.com/css/minecraft-4`

Imagens dos itens: `image-rendering: pixelated` para manter o estilo pixel art sem blur.

## UX — comportamentos esperados

1. Página carrega com todos os 10 itens no inventário (sem filtro).
2. Usuário digita `300` em "Preço máximo" e clica "Filtrar" → URL muda para `?price_max=300`, grid re-renderiza com menos itens.
3. Usuário clica "Ordenar por Ataque" → URL adiciona `sort_by=attack&order=asc`, itens reordenados.
4. Segundo clique em "Ordenar por Ataque" → `order=desc`.
5. Hover num slot → tooltip aparece com todas as informações do item.
6. Slots vazios não exibem tooltip.
7. Filtro + sort podem ser combinados simultaneamente.

## Imagens dos itens

As imagens vêm da `image_url` retornada pelo backend.
Base: `https://minecraft.wiki/images/`

Usar `<img>` nativo com:
```tsx
<img
  src={item.image_url}
  alt={item.name}
  width={32}
  height={32}
  style={{ imageRendering: "pixelated" }}
/>
```

> **Atenção ao Claude Code:** não usar `next/image` aqui — o domínio externo da wiki requereria configuração extra em `next.config.ts`. `<img>` nativo é suficiente e mais simples para este projeto.

## Como rodar

```bash
cd frontend
bun install
bun dev
# abre em http://localhost:3000
# backend deve estar rodando em http://localhost:8080
```