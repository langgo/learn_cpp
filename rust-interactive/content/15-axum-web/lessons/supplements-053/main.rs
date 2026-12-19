use axum::{
    Json, Router,
    body::{to_bytes, Body},
    extract::Request,
    http::Request as HttpRequest,
    middleware::{self, Next},
    response::{Response,IntoResponse},
    http::StatusCode,
    routing::post,
};
use serde::{Deserialize, Serialize};
use tower::ServiceExt;

#[derive(Deserialize)]
struct Input {
    value: u32,
}

#[derive(Serialize)]
struct Output {
    value: u32,
}

async fn inspect(req: Request, next: Next) -> Response {
    let (parts, body) = req.into_parts();
    let bytes = match to_bytes(body, 1024).await {
        Ok(bytes)=>bytes,
        Err(error)=>{let limited=std::error::Error::source(&error).is_some_and(|cause|cause.is::<http_body_util::LengthLimitError>());let status=if limited{StatusCode::PAYLOAD_TOO_LARGE}else{StatusCode::BAD_REQUEST};return (status,"body rejected").into_response();}
    };
    println!("middleware_len={}", bytes.len());
    let rebuilt = Request::from_parts(parts, Body::from(bytes));
    next.run(rebuilt).await
}

async fn echo(Json(input): Json<Input>) -> Json<Output> {
    println!("handler_called=true");
    Json(Output { value: input.value })
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = Router::new()
        .route("/echo", post(echo))
        .layer(middleware::from_fn(inspect));
    let req = HttpRequest::builder()
        .method("POST")
        .uri("/echo")
        .header("content-type", "application/json")
        .body(Body::from(r#"{"value":7}"#))
        .unwrap();
    let res = app.oneshot(req).await.unwrap();
    println!("status={}", res.status().as_u16());
    let body = to_bytes(res.into_body(), 1024).await.unwrap();
    println!("body={}", String::from_utf8(body.to_vec()).unwrap());
}
