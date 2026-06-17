# Como o sistema funciona

## Para rodar

1. Instale o [Docker Desktop](https://www.docker.com/products/docker-desktop) e abra o aplicativo
2. No terminal do VSCode, rode:
   ```
   docker-compose up --build
   ```
3. Aguarde finalizar o build, deve aparecer algo como
   ```
    [+] up 4/4
   ✔ Image sortingminecraft-backend        Built                                                                                                                                  19.9s
   ✔ Image sortingminecraft-frontend       Built                                                                                                                                  19.9s
   ✔ Container sortingminecraft-backend-1  Recreated                                                                                                                              0.1s
   ✔ Container sortingminecraft-frontend-1 Recreated                                                                                                                              0.1s
   Attaching to backend-1, frontend-1
   ```
4. Acesse `http://localhost:3000` no navegador

## O fluxo completo de um clique até o bubble sort

```
[1] Usuário clica em "Valor"
        │
        ▼
[2] FilterBar.tsx — chama onSort("price")
        │
        ▼
[3] InventoryApp.tsx — onSort() async
    ├── setSort({ key: "price", dir: "desc" })   → atualiza o botão ativo na tela
    └── fetchItems({ sort_by: "price", order: "desc" })
        │
        ▼
[4] api.ts — monta a URL
    GET http://localhost:8080/api/items?sort_by=price&order=desc
        │
        ▼
[5] router.c — router_handle()
    verifica: URI == "/api/items" && método == "GET"
    → chama item_controller_get_items(c, hm)
        │
        ▼
[6] item_controller.c — item_controller_get_items()
    extrai query params:
      sort_by = "price"
      order   = "desc"
    → chama item_service_get_items("price", "desc", items, &count)
        │
        ▼
[7] item_service.c — item_service_get_items()
        │
        ├─[7a]─→ item_repository_find_all()        ← PRIMEIRO: busca os dados
        │             SELECT ... FROM items;
        │             mapeia cada linha para struct Item
        │             retorna: array com os 10 itens brutos
        │
        └─[7b]─→ bubble_sort(items, 10, "price", desc=1)   ← DEPOIS: ordena
                      compara items[j].price vs items[j+1].price
                      desc=1 → troca quando a < b  (maior fica na frente)
                      resultado: array ordenado por preço decrescente
        │
        ▼
[8] item_controller.c — monta o JSON e responde
    serializa o array de Item em JSON via snprintf
    mg_http_reply(c, 200, ..., "[{...},{...}]")
        │
        ▼
[9] api.ts — fetchItems() resolve com Item[]
        │
        ▼
[10] InventoryApp.tsx
     setItems(fetched)
     → itemsWithIcon useMemo recomputa   (adiciona os ícones pixel-art)
     → visible useMemo recomputa         (aplica o filtro de texto, se houver)
     → InventoryGrid re-renderiza com os itens na nova ordem
```

---

## O que cada arquivo faz

| Arquivo             | Responsabilidade                                                      |
| ------------------- | --------------------------------------------------------------------- |
| `FilterBar.tsx`     | Exibe os botões. Chama `onSort(key)` quando clicado. Não decide nada. |
| `InventoryApp.tsx`  | Gerencia o estado. Chama o backend. Atualiza a lista na tela.         |
| `api.ts`            | Monta a URL com os query params e faz o fetch HTTP.                   |
| `router.c`          | Recebe todas as requisições e direciona para o controller certo.      |
| `item_controller.c` | Extrai os parâmetros da URL. Chama o service. Serializa o JSON.       |
| `item_service.c`    | Chama o repository e executa o bubble sort.                           |
| `item_repository.c` | Executa o SELECT no SQLite e preenche o array de structs.             |

---

## Os três botões e o que enviam ao backend

| Botão | Primeiro clique             | Segundo clique             |
| ----- | --------------------------- | -------------------------- |
| Nome  | `sort_by=name&order=asc`    | `sort_by=name&order=desc`  |
| Poder | `sort_by=attack&order=desc` | `sort_by=attack&order=asc` |
| Valor | `sort_by=price&order=desc`  | `sort_by=price&order=asc`  |

---

## Como o bubble sort decide o que comparar

```c
// item_service.c — bubble_sort()

if (strcmp(sort_by, "price") == 0) {
    float a = items[j].price, b = items[j+1].price;
    should_swap = desc ? (a < b) : (a > b);

} else if (strcmp(sort_by, "name") == 0) {
    int cmp = strcmp(items[j].name, items[j+1].name);
    should_swap = desc ? (cmp < 0) : (cmp > 0);

} else {
    // padrão: attack
    float a = items[j].attack, b = items[j+1].attack;
    should_swap = desc ? (a < b) : (a > b);
}
```

- `price` e `attack` comparam floats — troca se um é maior que o outro
- `name` compara strings com `strcmp` — retorna negativo se j vem antes alfabeticamente,
  então no modo `desc` troca quando `cmp < 0`

---

## Como verificar que está funcionando

1. Compilar e rodar o backend:

   ```
   cd backend
   make
   ./black-market
   ```

2. Rodar o frontend:

   ```
   cd frontend
   bun dev
   ```

3. Abrir `http://localhost:3000` no navegador

4. Abrir DevTools → aba **Network**

5. Clicar em **"Valor"** → aparece a requisição:

   ```
   GET /api/items?sort_by=price&order=desc
   ```

   Itens na tela ordenados do mais caro para o mais barato.

6. Clicar em **"Valor"** de novo:

   ```
   GET /api/items?sort_by=price&order=asc
   ```

   Itens invertem para o mais barato primeiro.

7. Clicar em **"Poder"** → `sort_by=attack`

8. Clicar em **"Nome"** → `sort_by=name`
