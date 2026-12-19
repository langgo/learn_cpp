fn total() -> i32 {
    let inner = {
        let base = 4;
        base + 2
    };
    inner + 1
}

fn main() {
    println!("total={}", total());
}
