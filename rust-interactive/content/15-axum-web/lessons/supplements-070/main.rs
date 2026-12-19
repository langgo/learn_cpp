use axum::http::HeaderValue;
fn main() {
    let opaque = HeaderValue::from_bytes(&[b'a', 0x80]).unwrap();
    println!("bytes={:?} text_error={}", opaque.as_bytes(), opaque.to_str().is_err());
    println!("string_nonascii_error={}", HeaderValue::from_str("中").is_err());
    println!("crlf_error={}", HeaderValue::from_bytes(b"a\nb").is_err() && HeaderValue::from_bytes(b"a\rb").is_err());
    let tab = HeaderValue::from_static("a\tb");
    println!("tab_bytes={:?}", tab.as_bytes());
}
