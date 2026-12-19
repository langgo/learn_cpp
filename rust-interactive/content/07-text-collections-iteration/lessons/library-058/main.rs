fn main() {
    let numbers = [2, 4];
    let copied: Vec<i32> = numbers.iter().copied().collect();
    let words = vec![String::from("a"), String::from("b")];
    let mut cloned: Vec<String> = words.iter().cloned().collect();
    cloned[0].push_str("!");
    println!("copied={copied:?}");
    println!("cloned={cloned:?}, source={words:?}");
    let first: Option<String> = words.first().cloned();
    let missing: Option<&String> = None;
    println!("optional={first:?}, missing={:?}", missing.cloned());
}
