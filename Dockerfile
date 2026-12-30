FROM ubuntu:22.04

# docker.io: the server drives the host's Docker through the CLI
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    ca-certificates \
    cmake \
    docker.io \
    git \
    libssl-dev \
    libzmq3-dev \
    pkg-config \
 && rm -rf /var/lib/apt/lists/*

# oatpp 1.4.0 has no release tag, so both libraries are pinned to a commit
RUN git clone https://github.com/oatpp/oatpp.git /opt/oatpp \
 && git -C /opt/oatpp checkout f83d648fd82dc222ef88aabbafb68efbd7d7bf50 \
 && cmake -S /opt/oatpp -B /opt/oatpp/build -DOATPP_BUILD_TESTS=OFF \
 && cmake --build /opt/oatpp/build -j4 --target install

RUN git clone https://github.com/oatpp/oatpp-openssl.git /opt/oatpp-openssl \
 && git -C /opt/oatpp-openssl checkout 32c6ff8b59406470dbdff6dd65a21b671052abad \
 && cmake -S /opt/oatpp-openssl -B /opt/oatpp-openssl/build -DOATPP_BUILD_TESTS=OFF \
 && cmake --build /opt/oatpp-openssl/build -j4 --target install

WORKDIR /app
COPY . .
RUN cmake -S . -B build && cmake --build build -j4

# models.json is read relative to the build directory
WORKDIR /app/build
EXPOSE 8300
CMD ["./ainextus-server"]
