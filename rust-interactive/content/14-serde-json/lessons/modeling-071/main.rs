use serde::Deserialize;

#[derive(Debug, Deserialize)]
#[serde(tag = "kind")]
enum Event {
    Ping,
    Login { user: String },
    #[serde(other)]
    Unknown,
}

fn main() {
    let ping: Event = serde_json::from_str(r#"{"kind":"Ping"}"#).unwrap();
    let login: Event = serde_json::from_str(r#"{"kind":"Login","user":"ann"}"#).unwrap();
    let other: Event = serde_json::from_str(r#"{"kind":"Logout","user":"ann"}"#).unwrap();
    let user = match &login { Event::Login { user } => user.as_str(), _ => "<none>" };
    assert_eq!(user, "ann");
    println!("{ping:?} {login:?} {other:?}");
}
