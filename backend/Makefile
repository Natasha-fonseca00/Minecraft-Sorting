CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -O1
SRCS   = src/main.c \
         src/router.c \
         src/controllers/item_controller.c \
         src/services/item_service.c \
         src/repositories/item_repository.c \
         src/db/db.c \
         lib/mongoose.c \
         lib/sqlite3.c
OUT    = black-market

all:
	$(CC) $(CFLAGS) -o $(OUT) $(SRCS) -lm -lpthread -lws2_32

clean:
	rm -f $(OUT) data/market.db
