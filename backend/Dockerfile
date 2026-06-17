FROM gcc:12 AS builder

WORKDIR /app

COPY lib/ lib/
COPY src/ src/

RUN gcc -Wall -Wextra -std=c11 -O1 -D_GNU_SOURCE \
    -o black-market \
    src/main.c \
    src/router.c \
    src/controllers/item_controller.c \
    src/services/item_service.c \
    src/repositories/item_repository.c \
    src/db/db.c \
    lib/mongoose.c \
    lib/sqlite3.c \
    -lm -lpthread -ldl

FROM debian:12-slim

WORKDIR /app

COPY --from=builder /app/black-market .

RUN mkdir -p data

EXPOSE 8080

CMD ["./black-market"]
