fn main() {
    let left = String::from("Rust");
    let right = String::from("课");
    let combined = left + &right;
    println!("combined={combined}, right={right}");
    let kept = format!("{right}!");
    println!("new={kept}, original={right}");
}
