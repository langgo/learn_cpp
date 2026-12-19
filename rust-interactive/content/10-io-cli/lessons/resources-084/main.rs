use std::path::{Path, PathBuf};

fn main() {
    let p = Path::new("a.txt");
    println!("parent = {:?}", p.parent());
    println!("is_empty = {}", p.parent() == Some(Path::new("")));

    let mut buf = PathBuf::from("a.txt");
    println!("pop = {}", buf.pop());
    println!("after_pop = {:?}", buf);
    println!("joined = {:?}", buf.join("a.txt"));
}
