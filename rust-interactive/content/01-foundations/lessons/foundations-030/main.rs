fn main() {
    let values = [10, 20, 30];
    let index = std::hint::black_box(1usize);
    println!("selected={}", values[index]);
}
