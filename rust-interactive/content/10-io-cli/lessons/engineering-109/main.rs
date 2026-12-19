use std::io::Read;

fn main() {
    let mut target = String::from("keep");
    let mut cursor = std::io::Cursor::new(vec![b'a', 0xff]);
    let result = cursor.read_to_string(&mut target);
    println!("failed={} target={target}", result.is_err());

    let mut ok = String::new();
    let mut good = std::io::Cursor::new(b"hi");
    good.read_to_string(&mut ok).unwrap();
    println!("ok={ok}");
}
