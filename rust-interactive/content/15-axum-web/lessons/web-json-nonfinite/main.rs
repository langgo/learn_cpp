use axum::{Json, body::to_bytes, response::IntoResponse};
use serde::Serialize;
#[derive(Serialize)]
struct Reading { finite: f64, infinite: f64, nan: f64 }
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let reading = Reading { finite: 1.5, infinite: f64::INFINITY, nan: f64::NAN };
    let response = Json(reading).into_response();
    let status = response.status().as_u16();
    let media = response.headers()["content-type"].to_str().unwrap().to_owned();
    let body = to_bytes(response.into_body(), 1024).await.unwrap();
    println!("status={status} type={media} body={}", String::from_utf8(body.to_vec()).unwrap());
}
