struct Position {
    x: i32,
    y: i32,
}

fn main() {
    let position = Position { x: 4, y: 7 };
    let Position { y, x: horizontal } = position;
    println!("{} {}", horizontal, y);
}
