#pragma once

#include "net/connection.hpp"
#include "net/message.hpp"
#include "net/render_job.hpp"

namespace raytracer {

// Serves one welcomed worker, on the controller's side (RFC 04): sends the
// scene, then answers each `ready` with one task, `idle` or `done`, and places
// the pixels of results that pass the format checks. A `ready` while the
// worker has a task outstanding gets no answer. Returns after `done`;
// the caller then closes the connection. Throws std::runtime_error when the
// connection fails or carries an invalid message. A tile the worker doesn't
// bring back goes back to the job.
void serveWorker(Connection &connection, RenderJob &job, const Message &scene);

} // namespace raytracer
