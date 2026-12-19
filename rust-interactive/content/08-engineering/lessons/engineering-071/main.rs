#![allow(deprecated)]

#[deprecated(since = "0.2.0", note = "use next")]
fn old(value: u16) -> u32 {
    u32::from(value) + 1
}

#[allow(dead_code)]
fn next(value: u16) -> u32 {
    u32::from(value) + 1
}

fn main() {
    println!("next {}", old(4));
}
