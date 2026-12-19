enum File {
    Named(String),
}

fn main() {
    let file = File::Named(String::from("report"));
    let File::Named(_) = file;
    let File::Named(name) = file;
    println!("{}", name);
}
