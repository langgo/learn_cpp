use std::path::Path;

fn main() {
    let root = Path::new("/tmp/out");
    let inside = Path::new("/tmp/out/a/b.txt");
    let sibling = Path::new("/tmp/output/a.txt");

    let stripped = inside.strip_prefix(root);
    println!("inside_ok={} rest={:?}", stripped.is_ok(), stripped.ok());
    println!("sibling_ok={}", sibling.strip_prefix(root).is_ok());
}
