FROM ubuntu:latest

RUN apt-get update && \
    apt-get install -y build-essential

WORKDIR /app

VOLUME [ "/app/res" ]

COPY . /app

RUN make

ENTRYPOINT [ "./riscv-decode" ]
CMD [ "res/crc.bin" ]