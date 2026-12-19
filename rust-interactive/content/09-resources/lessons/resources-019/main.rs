fn main() {
    let mut owner = Box::new(String::from("heap"));
    owner.push('!');
    let moved = owner;
    let preview = moved.as_str();
    println!("preview={preview}");
    let text: String = *moved;
    println!("value={text}");

}
