# Concurrent LRU Cache Server

I built this multi-threaded C++ cache engine to learn low-level network programming, concurrency, and memory synchronization. It is a standalone, in-memory key-value store optimized for **O(1)** lookups and evictions over raw TCP sockets.

## Core Architecture

To achieve **O(1)** time complexity, the engine combines a **doubly linked list** (`std::list`) for eviction ordering and a **hash map** (`std::unordered_map`) for instant node lookup.

- **Pointer Splice**: Instead of allocating and deleting nodes during a read hit, I used `std::list::splice` to rewire node pointers. This avoids dynamic memory allocation overhead on hot paths.

- **Thread Safety**: The server spawns a detached background thread (`std::thread`) for every client connection. I secured the shared list and map pointers using a mutex (`std::mutex`) with RAII `std::lock_guard` to prevent race conditions during concurrent updates.

## Integration & Stress Testing

To demonstrate a real-world use case, I integrated this cache server as the **caching layer** for my Node.js URL Shortener. Instead of querying MongoDB for every redirect request, the Node.js gateway first communicates with the C++ cache over raw TCP sockets on **Port 5000**. Cache hits are served directly from memory, while cache misses fall back to MongoDB and are asynchronously written back into the cache, reducing database load and improving response latency.

To validate concurrent performance, I stress-tested the system using **Autocannon** and monitored runtime telemetry with **Prometheus** and **Grafana**.

### Cache Miss (First Hit)

On the first request, the C++ cache misses, forcing a fallback to MongoDB. Node.js then writes the retrieved record back to the C++ cache in the background:

![Cache Miss](images/cache_miss.png)

### Cache Hit (Subsequent Hits)

Once cached, all subsequent redirect requests are served directly from the C++ in-memory cache over TCP, bypassing MongoDB entirely and completing in microseconds:

![Cache Hit](images/cache_hit.png)

## Running the Server

### Build

```bash
docker build -t cpp-cache-server .
```

### Run

```bash
docker run -p 5000:5000 cpp-cache-server
```
