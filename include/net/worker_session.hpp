#pragma once

#include "net/connection.hpp"
#include "net/message.hpp"
#include "net/render_job.hpp"
#include "net/run_report.hpp"

#include <string>

namespace raytracer {

// Serves one welcomed worker, on the controller's side (RFC 04): sends the
// scene, then answers each `ready` with one task, `idle` or `done`, and places
// the pixels of results that pass the format checks. A `ready` while the
// worker has a task outstanding gets no answer. Each attempt goes into the
// report (RFC 06). Returns after `done`, or once the job is over; the caller
// then closes the connection. Throws Disconnected when the connection closes,
// std::runtime_error when it carries an invalid message. A tile the worker
// doesn't bring back goes back to the job.
void serveWorker(Connection &connection, const std::string &workerId, RenderJob &job,
                 RunReport &report, const Message &scene);

} // namespace raytracer
