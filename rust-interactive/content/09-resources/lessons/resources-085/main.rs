use std::cell::Cell;

fn main() {
    let a = Cell::new(1);
    let b = Cell::new(2);
    Cell::swap(&a, &b);
    println!("cells: a = {}, b = {}", a.get(), b.get());

    let mut x = 10;
    let mut y = 20;
    std::mem::swap(&mut x, &mut y);
    println!("values: x = {x}, y = {y}");

    let ra = &a;
    let rb = &b;
    println!("shared refs still readable: {}, {}", ra.get(), rb.get());
}
