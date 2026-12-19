fn main() {
    let mut left = String::from("left");
    let right = String::from("right");
    let writable = &mut left;
    writable.push_str("!");
    println!("writable={}", writable);
    let mut reader = &left;
    println!("first={}", reader);
    reader = &right;
    println!("next={}", reader);
}
