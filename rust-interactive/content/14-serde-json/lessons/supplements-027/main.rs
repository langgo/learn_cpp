use serde::Deserialize;
#[derive(Debug, Deserialize)]
struct Item { id: u32 }
fn main() {
    for input in [r#"{"id":"wrong"}"#, r#"{"id":1"#, r#"{"id":@}"#] {
        let error = serde_json::from_str::<Item>(input).unwrap_err();
        println!("{:?} has_position={}", error.classify(), error.line() > 0 && error.column() > 0);
    }
    let valid: Item = serde_json::from_str(r#"{"id":4}"#).unwrap();
    println!("valid={}", valid.id);
}
