UNAME_S := $(shell uname)

ifeq ($(origin FLOXBIN), undefined)
  ifeq ($(UNAME_S), Darwin)
    FLOXBIN := /usr/local/bin/flox
  else ifeq ($(UNAME_S), Linux)
    FLOXBIN := /usr/bin/flox
  else
    $(error Unsupported OS: $(UNAME_S))
  endif
endif

# The server is installed to $(PREFIX)/libexec and libquotes to $(PREFIX)/lib.
# Manifest builds do not add an rpath for a package's own libraries, so the
# server records one itself, relative to its own location. This also works
# when the package is moved, for example from a local build's temporary $out
# to the Nix store.
ifeq ($(UNAME_S), Darwin)
  LIB := libquotes.dylib
  LIB_FLAGS := -dynamiclib -install_name @rpath/$(LIB)
  RPATH_FLAGS := -Wl,-rpath,@loader_path/../lib
else
  LIB := libquotes.so
  LIB_FLAGS := -shared -fPIC
  RPATH_FLAGS := -Wl,-rpath,'$$ORIGIN/../lib'
endif

CFLAGS ?= -O2

all: quotes-app-c

$(LIB): quotes.c quotes.h
	$(CC) $(CFLAGS) $(LIB_FLAGS) -o $@ quotes.c

quotes-app-c: quotes_server.c quotes.h $(LIB)
	$(CC) $(CFLAGS) -o $@ quotes_server.c -L. -lquotes $(RPATH_FLAGS)

install: quotes-app-c
	$(if $(PREFIX),,$(error PREFIX is undefined))
	mkdir -p $(PREFIX)/bin $(PREFIX)/lib $(PREFIX)/libexec
	cp -p $(LIB) $(PREFIX)/lib/$(LIB)
	cp -p quotes.json $(PREFIX)/lib/quotes.json
	cp -p quotes-app-c $(PREFIX)/libexec/quotes-app-c
	rm -f $(PREFIX)/bin/quotes-app-c$(SUFFIX)
	echo "#!/usr/bin/env sh" > $(PREFIX)/bin/quotes-app-c$(SUFFIX)
	echo "export QUOTES_FILE=$(PREFIX)/lib/quotes.json" >> $(PREFIX)/bin/quotes-app-c$(SUFFIX)
	echo "exec $(PREFIX)/libexec/quotes-app-c" >> $(PREFIX)/bin/quotes-app-c$(SUFFIX)
	chmod +x $(PREFIX)/bin/quotes-app-c$(SUFFIX)

clean:
	rm -f quotes-app-c libquotes.so libquotes.dylib
	@$(FLOXBIN) build clean

.PHONY: all install clean
