use std::{future::Future, task::{Context, Waker}};
fn main() {
    let future = std::future::ready(7);
    let mut future = std::pin::pin!(future);
    let result = future.as_mut().poll(&mut Context::from_waker(Waker::noop()));
    println!("polled={result:?}");
}
