BIN := alloc.test
LIB := liballoc.a
OBJ := alloc.o

$(OBJ): src/alloc.c
	$(CC) -c src/alloc.c -I./lib -o $(OBJ)

$(LIB): $(OBJ)
	$(AR) rcs $(LIB) $(OBJ)

lib: $(LIB)

test: $(LIB)
	$(CC) test/test.c -L. -lalloc -I./lib -o $(BIN)

clean: 
	rm -rf $(BIN) $(LIB) $(OBJ)
