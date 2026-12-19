fn main() {
    let mut slot = Some(String::from("old"));
    let removed = slot.take();
    println!("{:?} {:?}", removed, slot);
    let replaced = slot.replace(String::from("new"));
    println!("{:?} {:?}", replaced, slot);
}
