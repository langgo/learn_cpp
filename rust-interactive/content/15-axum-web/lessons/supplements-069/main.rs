use axum::http::HeaderName;
fn main() {
    let dynamic = HeaderName::from_bytes(b"X-Trace").unwrap();
    let fixed = HeaderName::from_static("x-trace");
    println!("dynamic={dynamic} equal={}", dynamic == fixed);
    println!("invalid_error={}", HeaderName::from_bytes(b"bad name").is_err());
}
