struct Note {
    text: String,
}

fn main() {
    let mut note = Note { text: String::from("hi") };
    let Note { text } = &note;
    let shared: &String = text;
    println!("{}", shared);
    let Note { text } = &mut note;
    let editable: &mut String = text;
    editable.push_str("!");
    println!("{}", note.text);

    let Note { text: ref explicit } = note;
    println!("explicit={explicit}");
    let Note { text: ref mut changed } = note;
    changed.push_str("?");
    println!("changed={}", note.text);
    let &Note { text: ref fully_spelled } = &note;
    println!("fully={fully_spelled}");
}
