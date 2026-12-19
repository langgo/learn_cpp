use serde::Serialize;
#[derive(Serialize)]
struct Reading { finite: f64, infinite: f64, nan: f64 }
fn main() {
    let reading = Reading { finite: 1.5, infinite: f64::INFINITY, nan: f64::NAN };
    let encoded = serde_json::to_string(&reading).unwrap();
    let value: serde_json::Value = serde_json::from_str(&encoded).unwrap();
    println!("finite={} infinite_null={} nan_null={}", value["finite"], value["infinite"].is_null(), value["nan"].is_null());
    assert_eq!(value["finite"].as_f64(), Some(1.5));
}
