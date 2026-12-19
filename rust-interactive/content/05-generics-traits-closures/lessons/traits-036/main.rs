#[derive(Debug)]
struct Point {
    x: i32,
    y: i32,
}
fn main() {
    let point = Point { x: 2, y: 7 };
    println!("{:?}", point);
    println!("sum={}", point.x + point.y);
}
