fn main() {
    let value: serde_json::Value = serde_json::from_str(r#"{"id":3,"title":"read"}"#).unwrap();
    println!("id={:?} title={:?} id_text={:?}", value["id"].as_u64(), value["title"].as_str(), value["id"].as_str());
    let plain: serde_json::Value = serde_json::from_str(r#""ready""#).unwrap();
    println!("json={plain}, text={}", plain.as_str().unwrap());
}
