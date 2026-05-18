FROM alpine:latest

RUN apk update && apk upgrade && \
    apk add --no-cache \
        gcc \
        g++ \
        make \
        cmake \
        ca-certificates \
        musl-dev

WORKDIR /src

COPY . .

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release && \
    cmake --build build --target=tetris_server

ENV TETRIS_SERVER_PORT=4000 \
    TETRIS_HTTP_PORT=8080 \
    TETRIS_SERVER_NAME=tetris-server \
    TETRIS_LOG_LEVEL=info

CMD ["./build/tetris_server"]
