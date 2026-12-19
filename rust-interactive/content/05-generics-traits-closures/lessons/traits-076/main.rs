fn handoff<T>(item: T) -> T {
    fn keep<T>(item: T) -> T { item }
    keep(item)
}
fn main() {
    println!("count={}", handoff(12_u16));
    println!("note={}", handoff(String::from("queued")));
}
