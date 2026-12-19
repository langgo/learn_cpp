use std::{path::Path};

fn main() {
    let base = Path::new("course");
    let joined = base.join("notes");
    println!("relative={}", joined.is_relative());
    let rooted = std::env::current_dir().expect("current directory");
    println!("absolute_right={}", base.join(&rooted) == rooted);
    println!("dotdot_kept={}", base.join("../notes").components().any(|part| part == std::path::Component::ParentDir));

}
