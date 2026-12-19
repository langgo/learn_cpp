fn main() {
    let value = Some(String::from("12"));
    let borrowed = value.as_ref().is_some_and(|s| s.len() == 2);
    println!("borrowed={borrowed} value={value:?}");
    let check = value.is_some_and(|s| s.len() == 2);
    println!("check={check}");
    let none: Option<i32> = None;
    println!("none_or={} some_and={}", none.is_none_or(|x| x > 5), none.is_some_and(|x| x > 5));
    let some = Some(7);
    println!("some_none_or={}", some.is_none_or(|x| x > 5));
}
