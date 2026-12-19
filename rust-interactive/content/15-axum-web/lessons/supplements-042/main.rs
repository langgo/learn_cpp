use axum::{body::to_bytes, http::StatusCode, response::IntoResponse, Json};

async fn show(label: &str, response: axum::response::Response) {
    let status = response.status().as_u16();
    let media = response.headers()["content-type"].to_str().unwrap().to_owned();
    let body = to_bytes(response.into_body(), 1024).await.unwrap();
    println!("{label}={status} {media} {}", String::from_utf8(body.to_vec()).unwrap());
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    show("json", (StatusCode::CREATED, Json(2_u8)).into_response()).await;
    show("text", (StatusCode::UNPROCESSABLE_ENTITY, "count must be positive").into_response()).await;
}
