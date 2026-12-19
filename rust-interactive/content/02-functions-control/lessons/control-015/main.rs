fn capacity(stopped: bool) -> i32 {
    let value = if stopped {
        return 0;
    } else {
        5
    };
    value + 1
}

fn main() {
    println!("capacity={}", capacity(true));
}
