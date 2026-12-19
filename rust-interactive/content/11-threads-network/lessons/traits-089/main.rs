use std::error::Error;
use std::io;

fn require_send<T: Send>(value: T) -> T {
    value
}

fn main() {
    let err: Box<dyn Error + Send> = Box::new(io::Error::other("boom"));
    let moved = require_send(err);
    println!("checked={moved}");
    println!("downcast={:?}", moved.downcast_ref::<io::Error>().map(|e| e.kind()));
}
