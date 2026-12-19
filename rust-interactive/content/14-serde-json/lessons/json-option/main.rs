use serde::{Serialize, Deserialize};
#[derive(Serialize, Deserialize)]
struct Task { title: String }
fn main() {
    let present: Option<String> = serde_json::from_str(r#""note""#).unwrap();
    let absent: Option<String> = serde_json::from_str("null").unwrap();
    println!("some={} none={}", serde_json::to_string(&present).unwrap(), serde_json::to_string(&absent).unwrap());
    let task = Some(Task { title: String::from("draft") });
    let json = serde_json::to_string(&task).unwrap();
    let restored: Option<Task> = serde_json::from_str(&json).unwrap();
    let same = restored.as_ref().is_some_and(|value| value.title == "draft");
    println!("object={json} restored={same}");
}
