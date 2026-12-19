fn main() {
    let bytes = vec![82_u8, 255];
    let invalid_address = bytes.as_ptr();
    match String::from_utf8(bytes) {
        Ok(text) => println!("text={text:?}"),
        Err(error) => {
            println!("invalid_at={}", error.utf8_error().valid_up_to());
            let recovered = error.into_bytes();
            println!("recovered={recovered:?}");
            println!("reused_invalid={}", invalid_address == recovered.as_ptr());
        }
    }

    let bytes = vec![79, 75];
    let valid_address = bytes.as_ptr();
    let decoded = String::from_utf8(bytes).unwrap();
    println!("decoded={decoded:?} reused_valid={}", valid_address == decoded.as_ptr());

    let text = String::from("OK");
    println!("borrowed={:?}", text.as_bytes());
    let address = text.as_ptr();
    let mut owned = text.into_bytes();
    println!("owned={owned:?}");
    println!("same_buffer={}", address == owned.as_ptr());
    owned[0] = b'o';
    println!("edited={owned:?}");
    for owned in [vec![b'A', 0xe4, 0xb8], vec![b'A', 0xff]] {
        let failure = String::from_utf8(owned).unwrap_err();
        let error = failure.utf8_error();
        println!("prefix={} truncated={} bytes={:?}", error.valid_up_to(), error.error_len().is_none(), failure.into_bytes());
    }
}
