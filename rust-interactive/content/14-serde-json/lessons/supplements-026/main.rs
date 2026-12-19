use serde::Serialize;
#[derive(Serialize)]
struct Task { id: u32, title: String }
fn main() {
    let task = Task { id: 3, title: String::from("read \"Rust\"") };
    let encoded = serde_json::to_string(&task).unwrap();
    let value: serde_json::Value = serde_json::from_str(&encoded).unwrap();
    assert_eq!(value["id"].as_u64(), Some(u64::from(task.id)));
    assert_eq!(value["title"].as_str().unwrap(), task.title);
    println!("id_number={} title={}", value["id"].is_number(), value["title"].as_str().unwrap());
}
