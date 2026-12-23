

test:
	./test.sh

c:
	./test.sh quotes-app-c

cpp:
	./test.sh quotes-app-cpp

go:
	./test.sh quotes-app-go

jvm:
	./test.sh quotes-app-jvm

nodejs:
	./test.sh quotes-app-nodejs

php:
	./test.sh quotes-app-php

ruby:
	./test.sh quotes-app-ruby

rust:
	./test.sh quotes-app-rust

pip:
	./test.sh quotes-app-pip


clean:
	@for dir in $(shell ls -d */ | tr -d '/'); do \
	if [ -f $$dir/Makefile ]; then \
          echo $$dir ;\
          $(MAKE) -C $$dir clean; \
	fi; \
	done
