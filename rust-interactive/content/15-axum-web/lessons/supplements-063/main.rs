use axum::{body::to_bytes, response::IntoResponse, Json};
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let response = ([("content-type", "application/vnd.report+json")], Json(3_u8)).into_response();
    println!("status={}", response.status().as_u16());
    println!("media={}", response.headers()["content-type"].to_str().unwrap());
    let body = to_bytes(response.into_body(), 1024).await.unwrap();
    println!("body={}", std::str::from_utf8(&body).unwrap());
}
