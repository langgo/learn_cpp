fn main() {
    let mut pair = (String::from("left"), String::from("right"));
    let left = &mut pair.0;
    let right = &mut pair.1;
    left.push_str("L");
    right.push_str("R");
    println!("left={} right={}", left, right);
}
