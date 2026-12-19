fn r#gen(size: i32) -> i32 {
    size + 1
}

fn main() {
    let r#type = r#gen(4);
    println!("value={}", r#type);
}
