use serde::Serialize;

#[derive(Serialize)]
#[serde(tag = "kind")]
enum Event {
    Created { id: u32 },
    Ping,
    Removed(u32),
}

fn show<T: Serialize>(value: &T) -> String {
    match serde_json::to_string(value) {
        Ok(text) => text,
        Err(error) => format!("error: {error}"),
    }
}

fn main() {
    println!("created={}", show(&Event::Created { id: 7 }));
    println!("ping={}", show(&Event::Ping));
    println!("removed={}", show(&Event::Removed(9)));
}
