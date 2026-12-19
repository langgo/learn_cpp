enum Color {
    Red,
    Blue,
}

enum Paint {
    Solid(Color),
    Clear,
}

fn describe(paint: Paint) {
    match paint {
        Paint::Solid(Color::Red) => println!("red"),
        Paint::Solid(Color::Blue) => println!("blue"),
        Paint::Clear => println!("clear"),
    }
}

fn main() {
    describe(Paint::Solid(Color::Red));
    describe(Paint::Solid(Color::Blue));
    describe(Paint::Clear);
}
