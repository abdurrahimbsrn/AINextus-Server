# AI Nextus Server

A C++17 server for running AI models as Docker containers on your own machine.
It downloads, starts, stops and removes model containers, and forwards HTTP
requests to the running models over ZeroMQ.

The web interface lives in a separate repository:
[ainextus-dashboard](https://github.com/abdurrahimbsrn/ainextus-dashboard).

```
dashboard / client --HTTP--> AI Nextus Server --ZeroMQ--> model container
                                    |
                                    +--docker CLI--> pull / run / stop / rmi
```

## Security

The API has **no authentication** and controls Docker on the host. It listens on
`127.0.0.1` by default. Do not expose it to a network you do not trust. Any web
page open in a browser on the same machine may also be able to send it requests.

## Requirements

- Linux, CMake 3.12+, a C++17 compiler
- Docker, usable by the user running the server
- [oatpp](https://github.com/oatpp/oatpp) and
  [oatpp-openssl](https://github.com/oatpp/oatpp-openssl) 1.4.0 (the
  [Dockerfile](Dockerfile) shows the exact commits)
- OpenSSL and libzmq, including the `zmq.hpp` C++ header

## Build and run

```bash
cmake -S . -B build
cmake --build build -j4
cd build && ./ainextus-server
```

Start it from inside `build/`: the model list is read from
`../src/storage/models.json`, and is written back when you shut the server down
through the API.

With Docker:

```bash
docker build -t ainextus-server .
docker run --rm --network host \
  -v /var/run/docker.sock:/var/run/docker.sock ainextus-server
```

## Configuration

| Variable | Default | Purpose |
|---|---|---|
| `AINEXTUS_HOST` | `127.0.0.1` | Address the server listens on (port 8300) |
| `AINEXTUS_CORS_ORIGIN` | `http://localhost:3000` | Origin allowed to read API responses |
| `AINEXTUS_CATALOG_HOST` | not set | Optional HTTPS host serving extra models at `/api/get-models.php` |

Only set `AINEXTUS_CATALOG_HOST` to a host you control: it decides which images
can be run.

## API

| Method | Path | Body |
|---|---|---|
| GET | `/api/models` | |
| POST | `/api/download-model` | `{"id": 1}` |
| POST | `/api/start-model` | `{"id": 1}` |
| POST | `/api/stop-model` | `{"id": 1}` |
| POST | `/api/delete-model` | `{"id": 1}` |
| POST | `/ainextus/{container}` | Passed to the model as is; its reply is returned |
| GET | `/system/getStatus` | |
| POST | `/system/scan` | Re-syncs model states with Docker |
| POST | `/system/shutDown` | Stops all models and the server |

## Adding a model

Add an entry to `src/storage/models.json`. The server runs
`ainextus/<container>:latest`, so the image must have that name, and it must
listen for ZeroMQ requests (REP socket) on port 5555.

## License

[MIT](LICENSE)
