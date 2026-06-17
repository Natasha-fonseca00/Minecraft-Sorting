# Black Market — Projeto de Estudo

Sistema de inventário estilo Minecraft com filtro e ordenação de itens.
Atividade acadêmica (FIEP/SENAI) — foco em algoritmos de filtro e sort em C.

## Stack

| Camada     | Tecnologia                          |
|------------|--------------------------------------|
| Backend    | C (C11) + mongoose.c + sqlite3       |
| Frontend   | Next.js 15 (App Router) + React 19  |
| Runtime    | Bun                                  |
| Banco      | SQLite (arquivo local, sem instância)|

## Estrutura de pastas

```
black-market/
├── backend/
│   ├── src/
│   │   ├── main.c
│   │   ├── router.c / router.h
│   │   ├── controllers/
│   │   │   └── item_controller.c / .h
│   │   ├── services/
│   │   │   └── item_service.c / .h
│   │   ├── repositories/
│   │   │   └── item_repository.c / .h
│   │   ├── db/
│   │   │   └── db.c / db.h
│   │   └── models/
│   │       └── item.h
│   ├── lib/
│   │   ├── mongoose.c
│   │   └── mongoose.h
│   ├── data/
│   │   └── market.db          ← gerado automaticamente no primeiro run
│   └── Makefile
└── frontend/
    ├── app/
    │   ├── layout.tsx
    │   └── page.tsx            ← Server Component
    ├── components/
    │   ├── InventoryGrid.tsx
    │   ├── ItemSlot.tsx
    │   ├── ItemTooltip.tsx
    │   ├── FilterBar.tsx
    │   └── SortControls.tsx
    └── lib/
        └── api.ts              ← fetch wrapper tipado
```

## Regras globais

- Backend roda na porta `8080`. Frontend consome `http://localhost:8080`.
- CORS deve estar habilitado no servidor C para aceitar requests do Next (porta 3000).
- Nunca usar autenticação — projeto de estudo, sem login.
- O banco é populado uma única vez via `db_seed()` chamada no `main.c` ao iniciar.
- Não há CRUD: o sistema é somente leitura (GET). Seed é fixo com 10 itens.
- Filter e sort acontecem **no backend C**, não no frontend.

## Pré-requisitos (PC novo/limpo)

- **MSYS2** — necessário para compilar o backend C no Windows.
  1. Baixar e instalar em https://www.msys2.org
  2. No terminal MSYS2, rodar: `pacman -S mingw-w64-x86_64-gcc make`
  3. Adicionar `C:\msys64\mingw64\bin` ao PATH do sistema
- **Bun** — runtime do frontend: https://bun.sh

## Como rodar

```bash
# Backend
cd backend
make
./black-market

# Frontend
cd frontend
bun install
bun dev
```

## Referências dos arquivos filhos

- Detalhes do backend → `backend/CLAUDE.md`
- Detalhes do frontend → `frontend/CLAUDE.md`