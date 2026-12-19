#[derive(PartialEq, Eq, PartialOrd, Ord)]
struct Position {
    row: u32,
    column: u32,
}
#[derive(PartialEq, Eq, PartialOrd, Ord)]
enum Phase {
    Later = 20,
    Earlier = 10,
}
fn main() {
    let a = Position { row: 1, column: 99 };
    let b = Position { row: 2, column: 0 };
    println!("position={:?}", a.cmp(&b));
    println!("phase={:?}", Phase::Later.cmp(&Phase::Earlier));
}
