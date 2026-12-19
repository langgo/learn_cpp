fn main() {
    let code = 0;
    let label = match code {
        0 => "zero",
        _ => "other",
    };
    println!("label={}", label);
}
