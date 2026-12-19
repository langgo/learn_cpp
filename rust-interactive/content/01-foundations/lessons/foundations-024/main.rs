fn main() {
    let record: (u8, bool, &str) = (7, true, "Ada");
    println!("id={} active={} name={}", record.0, record.1, record.2);
}
