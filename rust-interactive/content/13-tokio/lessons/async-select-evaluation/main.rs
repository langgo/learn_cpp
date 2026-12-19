use std::cell::Cell;
use std::future::{Ready, ready};

fn request(calls: &Cell<u8>) -> Ready<&'static str> {
    calls.set(calls.get() + 1);
    ready("checked")
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let eager_calls = Cell::new(0);
    let eager = tokio::select! {
        result = request(&eager_calls), if false => result,
        else => "skipped",
    };
    println!("eager={eager} calls={}", eager_calls.get());

    let deferred_calls = Cell::new(0);
    let deferred = tokio::select! {
        result = async { request(&deferred_calls).await }, if false => result,
        else => "skipped",
    };
    println!("deferred={deferred} calls={}", deferred_calls.get());

}
