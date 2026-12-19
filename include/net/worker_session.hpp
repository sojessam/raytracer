#pragma once

#include "net/connection.hpp"
#include "net/message.hpp"
#include "net/render_job.hpp"
#include "net/run_report.hpp"

#include <chrono>
#include <string>

namespace raytracer {

// Serves one welcomed worker, on the controller's side (RFC 04): sends the
// scene, then answers each `ready` with one task, `idle` or `done`, and places
// the pixels of results that pass the format checks. A `ready` while the
// worker has a task outstanding gets no answer. Each attempt goes into the
// report (RFC 06). Returns after `done`, or once the job is over; the caller
// then closes the connection. A silent or disconnected worker's unfinished
// tile goes back to the job. A partial frame uses the same silence deadline
// as a connection with no incoming bytes.
void serveWorker(Connection &connection, const std::string &workerId, RenderJob &job,
                 RunReport &report, const Message &scene,
                 std::chrono::milliseconds silenceTimeout = std::chrono::seconds(15));

} // namespace raytracer
