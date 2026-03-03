PLUGIN_NAME = mc-panel-hello
SO          = $(PLUGIN_NAME).so

CC      ?= gcc
CFLAGS  ?= -O2 -Wall -Wextra
CFLAGS  += -fPIC $(shell pkg-config --cflags glib-2.0)
LDFLAGS += -shared

INSTALL     ?= install
INSTALL_DIR ?= /usr/lib/mc/panel-plugins

SRCS = hello.c
OBJS = $(SRCS:.c=.o)

VPATH = ..

all: $(SO)

$(SO): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

%.o: %.c ../mc-panel-plugin.h
	$(CC) $(CFLAGS) -I.. -c -o $@ $<

clean:
	rm -f $(OBJS) $(SO)

install: $(SO)
	$(INSTALL) -d $(DESTDIR)$(INSTALL_DIR)
	$(INSTALL) -m 755 $(SO) $(DESTDIR)$(INSTALL_DIR)/$(SO)

uninstall:
	rm -f $(DESTDIR)$(INSTALL_DIR)/$(SO)

.PHONY: all clean install uninstall
