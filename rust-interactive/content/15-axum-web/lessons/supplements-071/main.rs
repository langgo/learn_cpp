use axum::http::{HeaderMap, HeaderValue};
fn main() {
    let mut headers = HeaderMap::new();
    let existed_first = headers.append("x-trace", HeaderValue::from_static("a"));
    let existed_second = headers.append("x-trace", HeaderValue::from_static("b"));
    println!("existed={existed_first},{existed_second}");
    println!("first={} count={}", headers.get("x-trace").unwrap().to_str().unwrap(), headers.get_all("x-trace").iter().count());
    let before: Vec<_> = headers.get_all("x-trace").iter().map(|value| value.to_str().unwrap()).collect();
    println!("before={before:?}");
    let old = headers.insert("x-trace", HeaderValue::from_static("c"));
    println!("old={} after_count={}", old.unwrap().to_str().unwrap(), headers.get_all("x-trace").iter().count());
    let after: Vec<_> = headers.get_all("x-trace").iter().map(|value| value.to_str().unwrap()).collect();
    println!("after={after:?}");
    println!("missing_one={} missing_all={}", headers.get("absent").is_none(), headers.get_all("absent").iter().count());
}
