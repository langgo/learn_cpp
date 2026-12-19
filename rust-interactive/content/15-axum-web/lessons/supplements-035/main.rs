use axum::{Json, http::StatusCode, response::IntoResponse};
use serde::Serialize;
use http_body_util::BodyExt;

#[derive(Serialize)]
struct Task { id: u32 }

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let response = (StatusCode::CREATED, Json(Task { id: 7 })).into_response();
    assert_eq!(response.headers()["content-type"], "application/json");
    println!("status={} media={}", response.status().as_u16(), response.headers()["content-type"].to_str().unwrap());
    let body = response.into_body().collect().await.unwrap().to_bytes();
    let value: serde_json::Value = serde_json::from_slice(&body).unwrap();
    assert_eq!(value["id"].as_u64(), Some(7));
    println!("id={}", value["id"]);

}
