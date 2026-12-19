fn main() {
    let value = std::hint::black_box(250u8);
    let increment = std::hint::black_box(5u8);
    println!("sum={}", value + increment);

    let boxes = 16u8;
    let each = 16u8;
    let widened = (boxes as u16) * (each as u16);
    println!("widened={widened}");
}
