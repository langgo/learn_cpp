fn fee(is_member: bool) -> i32 {
    if is_member {
        3
    } else {
        8
    }
}

fn main() {
    let amount = fee(true);
    println!("fee={}", amount);
}
