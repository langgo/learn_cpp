fn main() {
    let owner = String::from("cat");
    let view: &String = &owner;
    let cloned: &String = Clone::clone(&view);
    println!("same_target={}", std::ptr::eq(view, cloned));
    println!("{} {}", view, cloned);
}
