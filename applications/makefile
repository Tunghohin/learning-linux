CC = gcc
CFLAGS = -Wall -O2
BUILD_PATH = ./build

SRCS = $(wildcard ./${module}/*.c)

build: ${SRCS}
	@rm -rf ${BUILD_PATH}
	@mkdir -p ${BUILD_PATH}
	${CC} ${CFLAGS} -o ${BUILD_PATH}/main ${SRCS}

run:
	@${BUILD_PATH}/main

clean:
	@rm -rf ${BUILD_PATH}

.PHONY: build clean