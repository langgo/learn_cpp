use axum::http::{HeaderMap, HeaderValue, header::HeaderName};
fn main() {
    let name = HeaderName::from_bytes(b"X-Report").unwrap();
    println!("normalized={name}");
    let mut headers = HeaderMap::new();
    headers.insert(name, HeaderValue::from_static("Ready-AB"));
    for key in ["X-Report", "x-report", "X-REPORT"] {
        println!("{key}={}", headers.get(key).unwrap().to_str().unwrap());
    }
}
