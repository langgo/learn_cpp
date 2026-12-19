fn write_count<W: std::fmt::Write + ?Sized>(
    out: &mut W,
    count: u32,
) -> std::fmt::Result {
    writeln!(out, "count={count}")
}

struct Reject;
impl std::fmt::Write for Reject {
    fn write_str(&mut self, _: &str) -> std::fmt::Result {
        Err(std::fmt::Error)
    }
}

fn main(){
    let mut text = String::new();
    write_count(&mut text, 3).unwrap();
    let writer: &mut dyn std::fmt::Write = &mut text;
    write_count(writer, 7).unwrap();
    print!("{text}");
    println!("rejected={}", write_count(&mut Reject, 1).is_err());

    let record = format!("count={}", 9);
    let mut text_output = String::from("summary ");
    let mut byte_output = b"summary ".to_vec();
    std::fmt::Write::write_str(&mut text_output, &record).unwrap();
    std::io::Write::write_all(&mut byte_output, record.as_bytes()).unwrap();
    println!("text={text_output}");
    println!("bytes={}", String::from_utf8(byte_output).unwrap());
}
