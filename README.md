# AI Nextus Server

**Download, run and use AI models on your own machine, through one simple HTTP API.**

AI Nextus Server is a C++17 backend that manages AI models packaged as Docker
containers. It downloads a model, starts it, gives it an API address, and passes
your requests to it. You never deal with the model's Python version, libraries or
ports.

It is one half of AI Nextus. The web interface is
[ainextus-dashboard](https://github.com/abdurrahimbsrn/ainextus-dashboard).

![AI Nextus dashboard](https://raw.githubusercontent.com/abdurrahimbsrn/ainextus-dashboard/master/docs/models.png)

## Why it was built

Trying out an AI model is often harder than using it:

- **Every model has its own dependencies.** Framework, library and Python
  versions clash as soon as you run more than one.
- **Sensitive data cannot always leave the building.** Sending it to a cloud API
  is not an option for many teams.
- **Every model is called differently**, so each integration starts from scratch.

AI Nextus answers this with three ideas:

| Problem | Approach |
|---|---|
| Conflicting dependencies | Each model runs isolated in its own Docker container |
| Data privacy | Models run locally; requests go to a container on your machine |
| Different interfaces | Every model is reached at `POST /ainextus/{container}` |

It is aimed at developers, researchers and teams who want to prototype with AI
models or add them to their own software without relying on a cloud service.

## What it does

- Downloads, starts, stops and deletes model containers
- Picks a free port for each model and hides it behind a fixed address
- Forwards HTTP requests to the model over ZeroMQ and returns its reply
- Rescans Docker, so models started or removed elsewhere show up correctly
- Reports CPU, memory, model disk usage, uptime and request counts

## How it works

```
 dashboard or your app
          |
          |  HTTP (port 8300)
          v
 +---------------------+   docker CLI    +--------+
 |  AI Nextus Server   | --------------> | Docker |
 +---------------------+  pull/run/stop  +--------+
          |
          |  ZeroMQ (automatically chosen port)
          v
 +---------------------+
 |   model container   |  listens on port 5555 inside
 +---------------------+
```

1. You ask the server to start a model.
2. It finds a free port and runs the model's container on it.
3. You send a request to `/ainextus/{container}`.
4. The server passes the body to the model unchanged and returns the answer.

## Included models

| Model | Task | Approx. size | Source |
|---|---|---|---|
| TinyLlama 1.1B Chat | Chat and text generation | 11.3 GB | [TinyLlama-ZMQ-Server](https://github.com/abdurrahimbsrn/TinyLlama-ZMQ-Server) |
| YOLOv5s-Face | Face detection | 5.2 GB | [YOLOv5-Face-Detection-Docker-Service](https://github.com/abdurrahimbsrn/YOLOv5-Face-Detection-Docker-Service) |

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

## Example: from download to answer

With the server running:

```bash
# Sync the model list with what is really on this machine
curl -X POST http://localhost:8300/system/scan

# Download and start TinyLlama (id 1); the download takes a while
curl -X POST http://localhost:8300/api/download-model \
  -H "Content-Type: application/json" -d '{"id": 1}'
curl -X POST http://localhost:8300/api/start-model \
  -H "Content-Type: application/json" -d '{"id": 1}'

# Ask it something
curl -X POST http://localhost:8300/ainextus/tinyllama \
  -d '{"prompt": [{"role": "user", "content": "What is Docker?"}], "max_tokens": 60}'
```

The reply is JSON with the text in `response`. The first answer can take longer
while the model loads.

Face detection works the same way: start model `3`, then send
`{"image_base64": "..."}` to `/ainextus/yolov5s-face`. It returns the
coordinates and confidence of each face.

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

## Project structure

```
src/
├── controller/   HTTP endpoints
├── service/      Business logic; one handler per model operation
├── client/       Docker CLI and ZeroMQ clients
├── storage/      Model list in memory and in models.json
├── dto/          JSON request and response types
└── util/         System metrics and environment variables
```

## Limitations

- No authentication (see [Security](#security)).
- Containers are started without GPU access, so models run on the CPU.
- One container per model.
- Linux only: system metrics are read from `/proc`.

## Built with

C++17, [oatpp](https://github.com/oatpp/oatpp),
[ZeroMQ](https://zeromq.org), Docker and CMake.

## License

[MIT](LICENSE)
