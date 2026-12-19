fn main() {
    let value = 12_i32;
    let low = 0;
    let high = 10;
    println!("bounded={}", value.clamp(low, high));
    println!("edge={}", high.clamp(low, high));
    println!("same_bounds={}", value.clamp(5, 5));
}
