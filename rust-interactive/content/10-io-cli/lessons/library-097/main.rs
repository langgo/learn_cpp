use std::path::Path;

fn show(name: &str) {
    let path = Path::new(name);
    println!("{} => ext={:?} stem={:?}", name, path.extension(), path.file_stem());
}

fn main() {
    show(".env");
    show("archive.tar.gz");
    show("report.txt");
    show("report.");
}
