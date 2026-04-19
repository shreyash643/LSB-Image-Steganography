OBJ =$(patsubst %.c,%.o,$(wildcard*.c),(wildcard*.h)

cal.exe:  $(OBJ)
 	gcc-o $@ $^

clean: 
	rm*.o *.exe
