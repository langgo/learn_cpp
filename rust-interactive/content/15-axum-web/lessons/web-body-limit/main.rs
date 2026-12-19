use axum::{Router, body::{Body}, http::{Request, StatusCode}, routing::post};
use tower::ServiceExt;
async fn text(body: String) -> (StatusCode, String) { (StatusCode::CREATED, body) }
use axum::extract::DefaultBodyLimit;
#[tokio::main(flavor = "current_thread")]
async fn main(){let app=Router::new().route("/short",post(text).layer(DefaultBodyLimit::max(4)));
for (name,bytes) in [("at","éé".as_bytes()),("over","ééx".as_bytes()),("invalid",b"\xff".as_slice())]{let response=app.clone().oneshot(Request::post("/short").body(Body::from(bytes)).unwrap()).await.unwrap();println!("{name} {}",response.status().as_u16());}}
