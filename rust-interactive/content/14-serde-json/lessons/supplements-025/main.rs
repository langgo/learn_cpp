use serde::Deserialize;
#[derive(Deserialize)]
struct Task { id: u32, title: String }
fn main() {
    let json = r#"{"id":2,"title":"read"}"#;
    let task: Task = serde_json::from_str(json).unwrap();
    println!("id={} title={}", task.id, task.title);
}
