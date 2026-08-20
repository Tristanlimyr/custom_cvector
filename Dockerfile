FROM ubuntu:22.04

RUN apt-get update \
    && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
       binutils build-essential ca-certificates gcc libc6-dev \
    && rm -rf /var/lib/apt/lists/*

COPY cvector.c cvector_fuzzer.c build.sh /src/
RUN chmod +x /src/build.sh \
    && ln -s /src/build.sh /usr/local/bin/compile \
    && cd /src \
    && /src/build.sh

WORKDIR /src
CMD ["/bin/sh", "-c", "sleep infinity"]
