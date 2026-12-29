#include "WebRequestQueue.hpp"

#include <arc/time/Sleep.hpp>

using namespace geode::prelude;

// futures are lazy, so the request is only sent once the delay has passed
static arc::Future<web::WebResponse> sendDelayed(web::WebFuture future, std::uint64_t delay)
{
	co_await arc::sleep(asp::Duration::fromMillis(delay));
	co_return co_await std::move(future);
}

void WebRequestQueue::enqueue(Request req)
{
	m_requests.emplace(std::move(req));
}

void WebRequestQueue::flush()
{
	if (m_is_running || m_requests.empty()) return;

	auto [future, callback] = std::move(m_requests.front());
	m_requests.pop();
	m_is_running = true;

	async::spawn(
		sendDelayed(std::move(future), m_sleep_time),
		[this, callback = std::move(callback)](web::WebResponse res) mutable {
			callback(std::move(res));

			m_is_running = false;
			this->flush();
		}
	);
}
