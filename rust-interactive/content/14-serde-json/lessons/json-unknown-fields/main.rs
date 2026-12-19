use serde::Deserialize;
#[derive(Debug, Deserialize)]
struct Request { user: String }
fn main() {
    let accepted = serde_json::from_str::<Request>(r#"{"user":"Lin","extra":true}"#);
    let name = accepted.as_ref().ok().map(|value| value.user.as_str());
    println!("accepted={} name={name:?}", accepted.is_ok());
}
