# Backend — C

Servidor HTTP real em C puro. Sem frameworks além do mongoose.c para HTTP e sqlite3 para banco.

## Dependências

- **mongoose.c / mongoose.h** — servidor HTTP single-file. Disponível em https://github.com/cesanta/mongoose
- **sqlite3.h / sqlite3.c** — amalgamation single-file. Disponível em https://sqlite.org/amalgamation.html
- Ambos ficam em `lib/` e são compilados junto com o projeto via Makefile.

## Model — `item.h`

```c
typedef struct {
    int   id;
    char  name[64];
    char  type[32];     // sword, bow, axe, pickaxe, shield, trident, crossbow
    char  rarity[16];   // common, uncommon, rare, epic
    float attack;       // dano base (ex: 7.0 para diamond sword)
    float price;        // preço em moedas (ex: 320.0)
    char  image_url[256]; // URL direta da imagem na minecraft.wiki
} Item;
```

## Camadas

### db.c / db.h
- `db_init(const char *path)` — abre/cria o arquivo SQLite e cria a tabela `items` se não existir.
- `db_seed()` — verifica se a tabela está vazia; se sim, insere os 10 itens fixos.
- `db_get_handle()` — retorna o ponteiro `sqlite3*` global para uso nos repositories.

### item_repository.c / .h
- `item_repository_find_all(Item *out, int *count)` — SELECT sem filtro.
- Mapeia cada row SQLite → struct `Item`.
- Retorna o número de itens encontrados via `*count`.
- **Não faz filtro nem sort** — isso é responsabilidade do service.

### item_service.c / .h
Recebe o array bruto do repository e aplica, em ordem:
1. **Filtro por preço** (`price_max`) — laço simples, copia apenas itens com `price <= price_max` para novo array.
2. **Ordenação** (`sort_by` + `order`) — implementar com **Bubble Sort** (requisito da atividade).
   - `sort_by=attack` → compara `item.attack`
   - `sort_by=price`  → compara `item.price`
   - `order=asc` (padrão) ou `order=desc`

```c
void item_service_get_items(
    const char *sort_by,   // "attack" | "price" | NULL
    const char *order,     // "asc" | "desc" | NULL
    float price_max,       // 0 = sem filtro
    Item *out,
    int *count
);
```

### item_controller.c / .h
- Extrai query params da request do mongoose: `price_max`, `sort_by`, `order`.
- Converte `price_max` de string para float com `strtof()`.
- Chama `item_service_get_items(...)`.
- Serializa o array resultado em JSON manualmente (sem lib externa).
- Escreve a response com `mg_http_reply()`.

Formato JSON de saída:
```json
[
  {
    "id": 1,
    "name": "Diamond Sword",
    "type": "sword",
    "rarity": "rare",
    "attack": 7.0,
    "price": 320.0,
    "image_url": "https://minecraft.wiki/images/Diamond_Sword_JE3_BE3.png"
  }
]
```

### router.c / .h
- Único handler registrado no mongoose: `void router_handle(struct mg_connection *c, int ev, void *ev_data)`.
- Verifica método + URI:
  - `GET /api/items` → chama `item_controller_get_items()`
  - Qualquer outro → `mg_http_reply(c, 404, "", "{\"error\":\"not found\"}")`
- Adiciona header CORS: `"Access-Control-Allow-Origin: *\r\n"`.

### main.c
```c
int main(void) {
    db_init("data/market.db");
    db_seed();
    // inicia mongoose na porta 8080
    // registra router_handle
    // event loop
}
```

## Endpoints

| Método | Path        | Query params                                  |
|--------|-------------|-----------------------------------------------|
| GET    | /api/items  | `price_max` (float), `sort_by` (string), `order` (string) |

Exemplos:
```
GET /api/items
GET /api/items?price_max=300
GET /api/items?sort_by=attack&order=desc
GET /api/items?sort_by=price&order=asc&price_max=500
```

## Makefile

```makefile
CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
SRCS    = src/main.c src/router.c \
          src/controllers/item_controller.c \
          src/services/item_service.c \
          src/repositories/item_repository.c \
          src/db/db.c \
          lib/mongoose.c \
          lib/sqlite3.c
OUT     = black-market

all:
	$(CC) $(CFLAGS) -o $(OUT) $(SRCS) -lm -lpthread -ldl

clean:
	rm -f $(OUT) data/market.db
```

## Seed — 10 itens fixos

Itens reais do Minecraft. Os valores de `attack` seguem os dados oficiais do Java Edition.
As URLs de imagem seguem o padrão `https://minecraft.wiki/images/[Nome_Arquivo].png`.

| id | name             | type      | rarity   | attack | price  | image_url (arquivo)                  |
|----|------------------|-----------|----------|--------|--------|---------------------------------------|
| 1  | Diamond Sword    | sword     | rare     | 7.0    | 320.0  | `Diamond_Sword_JE3_BE3.png`          |
| 2  | Netherite Sword  | sword     | epic     | 8.0    | 850.0  | `Netherite_Sword_JE2_BE2.png`        |
| 3  | Diamond Axe      | axe       | rare     | 9.0    | 380.0  | `Diamond_Axe_JE3_BE3.png`            |
| 4  | Bow              | bow       | common   | 6.0    | 90.0   | `Bow_(pulling_2)_JE1_BE1.png`        |
| 5  | Crossbow         | crossbow  | uncommon | 6.5    | 150.0  | `Crossbow_JE2_BE2.png`               |
| 6  | Trident          | trident   | epic     | 9.0    | 700.0  | `Trident_JE2_BE2.png`                |
| 7  | Iron Sword       | sword     | common   | 6.0    | 80.0   | `Iron_Sword_JE3_BE3.png`             |
| 8  | Diamond Pickaxe  | pickaxe   | rare     | 5.0    | 290.0  | `Diamond_Pickaxe_JE3_BE3.png`        |
| 9  | Golden Sword     | sword     | uncommon | 4.0    | 60.0   | `Golden_Sword_JE3_BE3.png`           |
| 10 | Shield           | shield    | uncommon | 0.0    | 110.0  | `Shield_JE6.png`                     |

URL base completa: `https://minecraft.wiki/images/[arquivo acima]`

> **Atenção ao Claude Code:** ao implementar `db_seed()`, concatenar a base com o nome do arquivo para montar o `image_url` completo em cada INSERT.

## Observações importantes

- Serialização JSON é manual em C (sem cJSON ou similar) — usar `snprintf` em loop.
- Atenção ao encoding: `%g` para floats sem trailing zeros desnecessários.
- O `sqlite3.c` (amalgamation) é grande (~250k linhas). Compilar com `-O0` ou `-O1` para não travar o build durante desenvolvimento.
- `mongoose.c` precisa de `-lpthread` no Linux.