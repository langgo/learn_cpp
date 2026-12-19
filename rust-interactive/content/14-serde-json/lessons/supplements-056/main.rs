use serde::Serialize;

#[derive(Serialize)]
struct ProfileKeep {
    name: String,
    nickname: Option<String>,
}

#[derive(Serialize)]
struct ProfileOmit {
    name: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    nickname: Option<String>,
}

fn main() {
    let keep = ProfileKeep {
        name: String::from("ada"),
        nickname: None,
    };
    let omit = ProfileOmit {
        name: String::from("ada"),
        nickname: None,
    };
    println!("keep={}", serde_json::to_string(&keep).unwrap());
    println!("omit={}", serde_json::to_string(&omit).unwrap());
}
