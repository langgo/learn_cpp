use serde::Deserialize;

#[derive(Debug, Deserialize)]
struct Request {
    #[serde(rename = "user")]
    name: String,
    #[serde(default = "one")]
    count: u32,
    #[serde(default)]
    note: Option<String>,
}

fn one() -> u32 { 1 }

fn main() {
    let inputs = [
        r#"{"user":"Lin","extra":true}"#,
        r#"{"user":"Lin","count":null}"#,
        r#"{"user":"Lin","count":0,"note":null}"#,
        r#"{"name":"Lin"}"#,
    ];
    for input in inputs {
        match serde_json::from_str::<Request>(input) {
            Ok(value) => println!("ok:{}:{}:{:?}", value.name, value.count, value.note),
            Err(_) => println!("error"),
        }
    }
}
