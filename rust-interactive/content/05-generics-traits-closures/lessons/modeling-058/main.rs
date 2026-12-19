enum Event { Count(u8), Named { count: u8 } }
fn make(factory: fn(u8) -> Event) -> Event { factory(7) }
fn value(event: Event) -> u8 {
    match event { Event::Count(n) => n, Event::Named { count } => count }
}
fn main() {
    let tuple = make(Event::Count);
    let named = make(|count| Event::Named { count });
    println!("tuple={} named={}", value(tuple), value(named));
}
