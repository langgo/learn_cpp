use axum::{Json, Router, body::Body, http::{Request, StatusCode}, routing::post};
use serde::Deserialize;
use tower::ServiceExt;
#[derive(Deserialize)]
struct Input { title: String }
async fn create(Json(input): Json<Input>) -> StatusCode {
    if input.title.trim().is_empty() { StatusCode::BAD_REQUEST } else { StatusCode::CREATED }
}
async fn optional(payload: Option<Json<Input>>) -> &'static str {
    if payload.is_some() { "submitted" } else { "use defaults" }
}
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = Router::new().route("/tasks", post(create)).route("/preview", post(optional));
    for (media, body) in [("application/json", r#"{"title":"ok"}"#), ("application/json", r#"{"title":""}"#),
        ("application/json", "{"), ("application/json", r#"{"title":2}"#), ("text/plain", r#"{"title":"ok"}"#)] {
        let request = Request::builder().method("POST").uri("/tasks").header("content-type", media).body(Body::from(body)).unwrap();
        let response = app.clone().oneshot(request).await.unwrap();
        println!("{}", response.status().as_u16());
    }
    for media in [None, Some("application/json"), Some("text/plain")] {
        let mut request = Request::post("/preview");
        if let Some(value) = media {
            request = request.header("content-type", value);
        }
        let response = app.clone().oneshot(request.body(Body::from("{")).unwrap()).await.unwrap();
        println!("optional {media:?}: {}", response.status().as_u16());
    }
}
