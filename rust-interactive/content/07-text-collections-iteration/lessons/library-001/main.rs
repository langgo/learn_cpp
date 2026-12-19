fn main() {
    let bytes = [82_u8, 117, 115, 116];
    match std::str::from_utf8(&bytes) {
        Ok(text) => println!("text={text}, same={}", text.as_ptr() == bytes.as_ptr()),
        Err(error) => println!("invalid_at={}", error.valid_up_to()),
    }
    println!("bytes={bytes:?}");

}
