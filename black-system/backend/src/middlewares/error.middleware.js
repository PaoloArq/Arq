// src/middlewares/error.middleware.js
module.exports = (err, req, res, next) => {
  console.error(err.message);
  res.status(500).json({
    message: "Error interno",
    error: err.message
  });
};