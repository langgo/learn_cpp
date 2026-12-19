use std::ops::Add;

#[derive(Debug, Clone, Copy, PartialEq)]
struct Meters(i32);

impl Add for Meters {
    type Output = Meters;
    fn add(self, rhs: Meters) -> Meters {
        Meters(self.0 + rhs.0)
    }
}

fn main() {
    let a = Meters(1);
    let b = Meters(2);
    println!("a + b = {:?}", a + b);
    let x = 1i32;
    let y = 2i32;
    println!("i32 + i32 = {}", x + y);
    println!("&i32 + &i32 = {}", &x + &y);
}
