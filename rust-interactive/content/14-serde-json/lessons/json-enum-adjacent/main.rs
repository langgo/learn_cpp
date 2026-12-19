use serde::Serialize;
#[derive(Serialize)]
#[serde(tag = "kind", content = "data")]
enum Event { Created { id: u32 }, Ping, Removed(u32) }
fn main() {
    println!("created={}", serde_json::to_string(&Event::Created { id: 7 }).unwrap());
    println!("ping={}", serde_json::to_string(&Event::Ping).unwrap());
    println!("removed={}", serde_json::to_string(&Event::Removed(9)).unwrap());
}
