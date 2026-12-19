use std::ops::{Deref, DerefMut};
struct Note(String);
impl Deref for Note {
    type Target = String;
    fn deref(&self) -> &Self::Target { &self.0 }
}
impl DerefMut for Note {
    fn deref_mut(&mut self) -> &mut Self::Target { &mut self.0 }
}
fn main() {
    let mut note = Note(String::from("draft"));
    println!("before={}", note.len());
    note.push_str("-done");
    println!("after={}", note.as_str());
}
