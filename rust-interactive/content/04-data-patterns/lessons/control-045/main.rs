fn main() {
    const LOW: i32 = 1;
    const HIGH: i32 = 3;
    for value in [-2, 2, 9] {
        let label = match value {
            ..=0 => "below",
            LOW..=HIGH => "inside",
            4.. => "above",
        };
        println!("label={}", label);
    }
}
