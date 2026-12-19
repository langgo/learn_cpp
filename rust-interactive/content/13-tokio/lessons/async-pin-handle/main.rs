use std::{marker::PhantomPinned, pin::Pin};
struct Ticket { label: &'static str, _pin: PhantomPinned }
fn main() {
    let ticket: Pin<Box<Ticket>> = Box::pin(Ticket { label: "ready", _pin: PhantomPinned });
    let before = std::ptr::from_ref(ticket.as_ref().get_ref());
    let mut received = Vec::new();
    received.push(ticket);
    let accepted = received.pop().unwrap();
    let after = std::ptr::from_ref(accepted.as_ref().get_ref());
    assert_eq!(before, after);
    println!("pinned={} same_address={}", accepted.label, before == after);
}
