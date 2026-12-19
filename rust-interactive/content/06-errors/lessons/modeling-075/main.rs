fn main() {
    let some = Some(3);
    let none: Option<i32> = None;
    let mut calls = 0;
    let doubled = some.map(|v| { calls += 1; v * 2 });
    let missing = none.map(|v| { calls += 1; v * 2 });
    println!("doubled={doubled:?} missing={missing:?} calls={calls}");
    let text = Some(String::from("hi"));
    let len = text.as_ref().map(|s| s.len());
    println!("len={len:?} text={text:?}");
}
