struct Tags(Vec<String>);
impl IntoIterator for Tags {
    type Item = String;
    type IntoIter = std::vec::IntoIter<String>;
    fn into_iter(self) -> Self::IntoIter { self.0.into_iter() }
}
impl<'a> IntoIterator for &'a Tags {
    type Item = &'a String;
    type IntoIter = std::slice::Iter<'a, String>;
    fn into_iter(self) -> Self::IntoIter { self.0.iter() }
}
fn main() {
    let tags = Tags(vec![String::from("blue")]);
    for tag in &tags { println!("borrowed={tag}"); }
    for tag in tags { println!("owned={tag}"); }
}
