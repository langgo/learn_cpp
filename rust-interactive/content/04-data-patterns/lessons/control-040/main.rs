fn main() {
    let count = 2;
    let label = match count {
        0 => "empty",
        2 => "two",
        _ => "other",
    };
    println!("label={}", label);
}
