fn main() {
    let mut text = String::from("parent");
    let parent = &mut text;
    let child = &mut *parent;
    child.push_str("C");
    println!("child={}", child);
    parent.push_str("P");
    println!("parent={}", parent);
}
