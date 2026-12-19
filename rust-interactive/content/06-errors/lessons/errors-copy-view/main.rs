fn main() {
    let number = 7_i32;
    let borrowed = Some(&number);
    let copied: Option<i32> = borrowed.copied();
    let text = String::from("draft");
    let cloned: Option<String> = Some(&text).cloned();
    let absent: Option<&i32> = None;
    println!("copied={copied:?} number={number} cloned={cloned:?} text={text}");
    println!("absent={:?}", absent.copied());
}
