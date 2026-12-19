use std::fmt::Write as FmtWrite;
use std::io::Write as IoWrite;
fn main() {
    let mut text = String::new();
    write!(&mut text, "a{}", 1).unwrap();
    let mut bytes = Vec::new();
    write!(&mut bytes, "b{}", 2).unwrap();
    println!("text={text} bytes={bytes:?}");
    writeln!(&mut text, "!").unwrap();
    writeln!(&mut bytes, "!").unwrap();
    println!("text={text:?} bytes={bytes:?}");
}
