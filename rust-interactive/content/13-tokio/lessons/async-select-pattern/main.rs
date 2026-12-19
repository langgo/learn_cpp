use std::{future::{Future, ready}, task::{Context, Poll, Waker}};
type Report = Result<&'static str, &'static str>;

async fn first_ok(right: impl Future<Output = Report>) -> Option<&'static str> {
    tokio::select! {
        Ok(report) = ready::<Report>(Err("left")) => Some(report),
        Ok(report) = right => Some(report),
        else => None,
    }
}

fn poll_once<F: Future>(future: F) -> Poll<F::Output> {
    let mut future = std::pin::pin!(future);
    future.as_mut().poll(&mut Context::from_waker(Waker::noop()))
}

fn main() {
    println!("pattern_ready={:?}", poll_once(first_ok(ready(Err("right")))));
    println!("pattern_pending={:?}", poll_once(first_ok(std::future::pending())));
}
