fn sample() -> u32 {
    println!("sample");
    1
}

fn main() {
    let matched = match sample() {
        1 => "one",
        _ => "other",
    };
    println!("match={matched}");
    let branch = if sample() == 99 {
        "first"
    } else if sample() == 1 {
        "second"
    } else {
        "other"
    };
    println!("if={branch}");
}
