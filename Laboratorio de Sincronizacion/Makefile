CC = gcc
INC = -I.
FLAGS = -W -Wall
LIBS = -lpthread

SOURCES = client.c server.c lab7.c queue.c
OBJECTS = client.o server.o lab7.o queue.o


all: lab7

-include $(SOURCES:.c=.d)

lab7: $(OBJECTS)
	$(CC) $(LIBS) $(OBJECTS) -o $@

%.o: %.c
	$(CC) $(INC) $(FLAGS) -c $< -o $@

%.d: %.c
	@echo "Calculating depedencies for $<"
	@ set -e; $(CC) -MM $(CFLAGS) $< \
                | sed 's/\($*\)\.o[ :]*/\1.o $@ : /g' > $@;
	@[ -s $@ ] || rm -f $@

clean:
	$(RM) *.o lab7 *.d *~

