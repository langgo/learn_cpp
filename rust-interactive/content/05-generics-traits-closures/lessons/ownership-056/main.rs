fn make_text() -> String {
    let local = String::from("local data");
    local
}
fn main() { let text = make_text(); println!("text={text}"); }
