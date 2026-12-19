fn main() {
    let text = String::from("temporary");
    println!("before={}", text);
    std::mem::drop(text);
    println!("after drop");
}
