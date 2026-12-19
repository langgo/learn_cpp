fn main() {
    let mut note = Some(String::from("memo"));
    let shared = note.as_ref();
    println!("{:?}", shared);
    let editable = note.as_mut();
    match editable {
        Some(text) => text.push_str("!"),
        None => (),
    }
    println!("{:?}", note);
}
