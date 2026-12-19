use serde::Deserialize;
#[derive(Deserialize)]
#[serde(untagged)]
enum Record {
    Brief { name: String },
    Detailed { name: String, age: u8 },
}
fn main() {
    let record: Record = serde_json::from_str(r#"{"name":"Ada","age":37}"#).unwrap();
    match record {
        Record::Brief { name } => println!("brief={name}"),
        Record::Detailed { name, age } => println!("detailed={name}:{age}"),
    }
}
