use serde::Deserialize;
#[derive(Debug, Deserialize)]
struct Item { id: u32 }
fn main() {
    let value: Item = serde_json::from_str("[7]").unwrap();
    let invalid = serde_json::from_str::<Item>("[false]").unwrap_err();
    println!("id={} invalid={:?}", value.id, invalid.classify());
}
