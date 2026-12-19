struct Point {
    x: i32,
    y: i32,
}

impl Point {
    fn new(x: i32, y: i32) -> Self {
        Self { x, y }
    }

    fn read_x(&self) -> i32 {
        self.x
    }
}

fn main() {
    let point = Point::new(2, 5);
    println!("{} {}", point.read_x(), point.y);
}
