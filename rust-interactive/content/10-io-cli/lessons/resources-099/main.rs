use std::path::PathBuf;

fn main() {
    let mut path = PathBuf::from("/data/reports");
    path.push("2024");
    path.push("/etc/hosts");
    println!("{}", path.display());
    let removed = path.pop();
    println!("{} {}", removed, path.display());
    let mut nested = PathBuf::from("data");
    nested.push("..");
    nested.push("other");
    println!("{}", nested.display());
}
