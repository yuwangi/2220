FROM debian:bullseye-slim

RUN apt-get update && apt-get install -y \
    build-essential \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . /app

RUN make clean && make

EXPOSE 8220

CMD ["./server"]
